/* 
 * Filter controller
 * Manages filter configuration and real-time adjustment
 */

#ifndef FILTER_CONTROLLER_H
#define FILTER_CONTROLLER_H

#include "lms_filter.h"
#include "audio_common.h"
#include <stddef.h>

/* Filter controller state */
typedef struct {
    LMSFilter *filter;           /* Main LMS filter */
    float step_size;             /* Current step size */
    float min_step_size;         /* Minimum allowed step size */
    float max_step_size;         /* Maximum allowed step size */
    float delay_compensation;    /* Delay compensation in samples */
    float delay_fine_tune;       /* Fine delay adjustment */
    int filter_enabled;          /* Filter enabled flag */
    int auto_tune;               /* Auto-tune mode */
} FilterController;

/* Create filter controller */
FilterController *filter_controller_create(
    size_t filter_length,
    float initial_step_size
);

/* Free filter controller */
void filter_controller_destroy(FilterController *controller);

/* Process audio with filter controller */
void filter_controller_process(
    FilterController *controller,
    const float *reference,
    const float *error,
    float *output,
    size_t frame_count
);

/* Get filtered output */
float filter_controller_get_filtered(const FilterController *controller);

/* Control functions */
void filter_controller_set_enabled(FilterController *controller, int enabled);
int filter_controller_get_enabled(const FilterController *controller);

void filter_controller_set_step_size(FilterController *controller, float step_size);
float filter_controller_get_step_size(const FilterController *controller);

void filter_controller_set_delay(FilterController *controller, float delay);
float filter_controller_get_delay(const FilterController *controller);

void filter_controller_set_delay_fine_tune(FilterController *controller, float tune);
float filter_controller_get_delay_fine_tune(const FilterController *controller);

void filter_controller_reset(FilterController *controller);

#endif /* FILTER_CONTROLLER_H */
