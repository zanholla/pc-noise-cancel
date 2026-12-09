/* 
 * Control interface
 * Handles user input and configuration
 */

#ifndef CONTROLS_H
#define CONTROLS_H

#include "filter_controller.h"
#include "delay_estimator.h"
#include "audio_common.h"
#include <stddef.h>
#include <stdio.h>

/* Control modes */
typedef enum {
    CONTROL_MODE_CONSOLE = 0,
    CONTROL_MODE_GUI,
    CONTROL_MODE_MIDI,
    CONTROL_MODE_NETWORK
} ControlMode;

/* User controls state */
typedef struct {
    ControlMode mode;              /* Control mode */
    int verbose;                   /* Verbose output flag */
    
    /* Delay controls */
    float delay_coarse;            /* Coarse delay adjustment (samples) */
    float delay_fine;              /* Fine delay adjustment (samples) */
    int auto_delay;                /* Auto-delay mode */
    
    /* Filter controls */
    float step_size;               /* LMS step size (learning rate) */
    int filter_enabled;            /* Filter enabled */
    
    /* Waveform controls */
    float waveform_amplitude;      /* Output amplitude scaling */
    float waveform_phase;          /* Phase adjustment */
    
    /* Loop mode for ANC */
    int loop_mode;                 /* Loop reference mode */
    int loop_start;                /* Loop start position (samples) */
    int loop_end;                  /* Loop end position (samples) */
    
    /* Assisted cancellation search */
    int search_mode;               /* Search mode enabled */
    float search_step;             /* Search step size */
    float search_range;            /* Search range */
    
    /* Status flags */
    int running;                   /* Processing running flag */
    int show_status;               /* Show status flag */
} UserControls;

/* Initialize user controls */
UserControls *controls_create(void);

/* Free user controls */
void controls_destroy(UserControls *controls);

/* Parse command line options */
int controls_parse_args(UserControls *controls, int argc, char *argv[]);

/* Process console command */
int controls_process_command(UserControls *controls, const char *command);

/* Update filter controller from controls */
void controls_apply_to_filter(UserControls *controls, FilterController *filter);

/* Update delay estimator from controls */
void controls_apply_to_delay(UserControls *controls, DelayEstimator *delay);

/* Print help */
void controls_print_help(void);

/* Print status */
void controls_print_status(UserControls *controls, FilterController *filter, DelayEstimator *delay);

#endif /* CONTROLS_H */
