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
    
    /* Waveform visualization buffer */
    float *waveform_buffer;      /* Last N samples for visualization */
    int waveform_size;           /* Size of waveform buffer */
    int waveform_pos;            /* Current write position */
    
    /* Loop mode for ANC reference */
    int loop_mode;               /* Loop reference mode */
    float *loop_buffer;          /* Buffer for looped reference */
    int loop_size;               /* Size of loop buffer */
    int loop_start;              /* Start position in loop */
    int loop_end;                /* End position in loop */
    
    /* Assisted cancellation search */
    float search_step;           /* Step size for search */
    float best_error;            /* Best error found during search */
    float best_delay;            /* Delay with best error */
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

/* Waveform visualization */
void filter_controller_set_waveform_size(FilterController *controller, int size);
const float *filter_controller_get_waveform(FilterController *controller, int *size);
void filter_controller_update_waveform(FilterController *controller, const float *data, int count);

/* Loop mode */
void filter_controller_enable_loop_mode(FilterController *controller, int enabled);
void filter_controller_set_loop_size(FilterController *controller, int size);
void filter_controller_set_loop_range(FilterController *controller, int start, int end);
int filter_controller_get_loop_mode(const FilterController *controller);

/* Assisted cancellation search */
void filter_controller_start_search(FilterController *controller, float search_range, float step);
int filter_controller_search_step(FilterController *controller, float reference, float error);
float filter_controller_get_best_delay(FilterController *controller);
void filter_controller_cancel_search(FilterController *controller);

#endif /* FILTER_CONTROLLER_H */
