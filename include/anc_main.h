/* 
 * Main application header
 * Project entry point and global state
 */

#ifndef ANC_MAIN_H
#define ANC_MAIN_H

/* Include all project headers */
#include "audio/audio.h"
#include "delay/delay.h"
#include "filter/filter.h"
#include "control/controls.h"

/* Global state structure */
typedef struct {
    /* Audio */
    AudioStream *stream;
    AudioParameters params;
    
    /* Processing */
    DelayEstimator *delay_estimator;
    FilterController *filter_controller;
    
    /* Controls */
    UserControls *controls;
    Config config;
    
    /* Status */
    int running;
    int verbose;
    
    /* Statistics */
    unsigned long frames_processed;
    double cpu_usage;
} ANCState;

/* Initialize state */
ANCState *anc_state_create(void);

/* Free state */
void anc_state_free(ANCState *state);

/* Initialize audio */
int anc_audio_init(ANCState *state);

/* Initialize processing */
int anc_processing_init(ANCState *state);

/* Run main loop */
int anc_main_loop(ANCState *state);

/* Cleanup */
void anc_cleanup(ANCState *state);

#endif /* ANC_MAIN_H */