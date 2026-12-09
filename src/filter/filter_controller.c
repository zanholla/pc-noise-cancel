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
    controller->search_mode = 0;
    controller->search_step = 0.1f;
    controller->best_error = 1e30f;
    controller->best_delay = 0.0f;
    
    /* Initialize dedicated search state */
    controller->search_state.center_delay = 0.0f;
    controller->search_state.search_range = 100.0f;
    controller->search_state.step = 0.5f;
    controller->search_state.best_delay = 0.0f;
    controller->search_state.best_error = 1e30f;
    controller->search_state.search_running = 0;
    controller->search_state.search_complete = 0;
    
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

/* Get loop start position */
int filter_controller_get_loop_start(const FilterController *controller) {
    if (!controller) return 0;
    return controller->loop_start;
}

/* Get loop end position */
int filter_controller_get_loop_end(const FilterController *controller) {
    if (!controller) return 0;
    return controller->loop_end;
}

/* Get search mode status */
int filter_controller_get_search_mode(const FilterController *controller) {
    if (!controller) return 0;
    return controller->search_mode;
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

/* Start dedicated search mode (interactive) */
void filter_controller_start_search_mode(FilterController *controller,
                                        float center_delay,
                                        float search_range,
                                        float step) {
    if (!controller) return;
    
    controller->search_state.center_delay = center_delay;
    controller->search_state.search_range = search_range;
    controller->search_state.step = step;
    controller->search_state.best_delay = center_delay;
    controller->search_state.best_error = 1e30f;
    controller->search_state.search_running = 1;
    controller->search_state.search_complete = 0;
    
    /* Reset fine delay to start of search range */
    controller->delay_fine_tune = 0.0f;
    controller->delay_compensation = center_delay - search_range / 2.0f;
}

/* Stop dedicated search mode */
void filter_controller_stop_search_mode(FilterController *controller) {
    if (!controller) return;
    controller->search_state.search_running = 0;
    controller->search_state.search_complete = 1;
}

/* Check if search is running */
int filter_controller_is_search_running(const FilterController *controller) {
    if (!controller) return 0;
    return controller->search_state.search_running;
}

/* Get best delay from search */
float filter_controller_get_search_best_delay(FilterController *controller) {
    if (!controller) return 0.0f;
    return controller->search_state.best_delay;
}

/* Get best error from search */
float filter_controller_get_search_best_error(FilterController *controller) {
    if (!controller) return 1e30f;
    return controller->search_state.best_error;
}

/* Process search during audio - returns 1 when search is complete */
int filter_controller_process_search(FilterController *controller, float reference, float error) {
    if (!controller || !controller->search_state.search_running) return 0;
    
    float current_error = fabsf(error);
    
    /* Track best error */
    if (current_error < controller->search_state.best_error) {
        controller->search_state.best_error = current_error;
        controller->search_state.best_delay = controller->delay_fine_tune;
    }
    
    /* Move to next delay */
    controller->delay_fine_tune += controller->search_state.step;
    
    /* Check if we've covered the search range */
    float current_delay = controller->delay_fine_tune;
    float range_start = controller->search_state.center_delay - controller->search_state.search_range / 2.0f;
    float range_end = controller->search_state.center_delay + controller->search_state.search_range / 2.0f;
    
    if (current_delay > range_end) {
        controller->search_state.search_running = 0;
        controller->search_state.search_complete = 1;
        return 1;
    }
    
    return 0;
}

/* Get search progress (0.0 to 1.0) */
float filter_controller_get_search_progress(const FilterController *controller) {
    if (!controller || !controller->search_state.search_running) return 1.0f;
    
    float current_delay = controller->delay_fine_tune;
    float range_start = controller->search_state.center_delay - controller->search_state.search_range / 2.0f;
    float range_end = controller->search_state.center_delay + controller->search_state.search_range / 2.0f;
    float total_range = range_end - range_start;
    
    if (total_range <= 0) return 1.0f;
    
    float progress = (current_delay - range_start) / total_range;
    return (progress < 0.0f) ? 0.0f : ((progress > 1.0f) ? 1.0f : progress);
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
    
    /* Apply loop mode if enabled */
    if (controller->loop_mode && controller->loop_buffer && controller->loop_size > 0) {
        for (size_t i = 0; i < frame_count; i++) {
            /* Store reference in loop buffer */
            int pos = (int)((controller->loop_start + i) % controller->loop_size);
            if (pos >= controller->loop_start && pos < controller->loop_end) {
                controller->loop_buffer[pos] = reference[i];
            }
        }
        /* Output from loop buffer */
        for (size_t i = 0; i < frame_count; i++) {
            int pos = (int)((controller->loop_start + i) % controller->loop_size);
            if (pos >= controller->loop_start && pos < controller->loop_end) {
                output[i] = controller->loop_buffer[pos];
            } else {
                output[i] = error[i];
            }
        }
    } else {
        lms_filter_process_block(
            controller->filter,
            error,
            reference,
            output,
            frame_count
        );
    }
    
    /* Perform search step if running */
    if (controller->search_state.search_running) {
        float current_error = 0.0f;
        for (size_t i = 0; i < frame_count; i++) {
            current_error += fabsf(error[i]);
        }
        current_error /= frame_count;
        
        /* Track best error */
        if (current_error < controller->search_state.best_error) {
            controller->search_state.best_error = current_error;
            controller->search_state.best_delay = controller->delay_compensation;
        }
        
        /* Move to next delay */
        controller->delay_compensation += controller->search_state.step;
        
        /* Check if we've covered the search range */
        float current_delay = controller->delay_compensation;
        float range_start = controller->search_state.center_delay - controller->search_state.search_range / 2.0f;
        float range_end = controller->search_state.center_delay + controller->search_state.search_range / 2.0f;
        
        if (current_delay > range_end) {
            controller->search_state.search_running = 0;
            controller->search_state.search_complete = 1;
        }
    }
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
