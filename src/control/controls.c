/* 
 * Control interface implementation
 * Handles user input and configuration
 */

#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "controls.h"

/* Create user controls */
UserControls *controls_create(void) {
    UserControls *controls = (UserControls *)malloc(sizeof(UserControls));
    if (!controls) return NULL;
    
    /* Initialize with defaults */
    controls->mode = CONTROL_MODE_CONSOLE;
    controls->verbose = 0;
    
    /* Delay controls */
    controls->delay_coarse = 0.0f;
    controls->delay_fine = 0.0f;
    controls->auto_delay = 0;
    
    /* Filter controls */
    controls->step_size = 0.01f;
    controls->filter_enabled = 1;
    
    /* Waveform controls */
    controls->waveform_amplitude = 1.0f;
    controls->waveform_phase = 0.0f;
    
    /* Status flags */
    controls->running = 0;
    controls->show_status = 1;
    
    return controls;
}

/* Free user controls */
void controls_destroy(UserControls *controls) {
    if (controls) {
        free(controls);
    }
}

/* Parse command line options */
int controls_parse_args(UserControls *controls, int argc, char *argv[]) {
    if (!controls || argc <= 0) return 0;
    
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--verbose") == 0) {
            controls->verbose = 1;
        } else if (strcmp(argv[i], "-q") == 0 || strcmp(argv[i], "--quiet") == 0) {
            controls->show_status = 0;
        } else if (strcmp(argv[i], "-c") == 0 || strcmp(argv[i], "--console") == 0) {
            controls->mode = CONTROL_MODE_CONSOLE;
        } else if (strcmp(argv[i], "--delay") == 0 && i + 1 < argc) {
            controls->delay_coarse = strtof(argv[++i], NULL);
        } else if (strcmp(argv[i], "--step") == 0 && i + 1 < argc) {
            controls->step_size = strtof(argv[++i], NULL);
        } else if (strcmp(argv[i], "--disable-filter") == 0) {
            controls->filter_enabled = 0;
        } else if (strcmp(argv[i], "--help") == 0) {
            controls_print_help();
            return 1;
        }
    }
    
    return 0;
}

/* Process console command */
int controls_process_command(UserControls *controls, const char *command) {
    if (!controls || !command) return -1;
    
    /* Skip whitespace */
    while (*command && isspace(*command)) command++;
    
    /* Check for empty command */
    if (*command == '\0') return 0;
    
    /* Parse command */
    if (strncmp(command, "help", 4) == 0 || command[0] == '?') {
        controls_print_help();
        return 0;
    } else if (strncmp(command, "status", 6) == 0) {
        controls->show_status = !controls->show_status;
        return 0;
    } else if (strncmp(command, "quit", 4) == 0 || strncmp(command, "exit", 4) == 0) {
        return -1;  /* Signal to exit */
    } else if (strncmp(command, "delay", 5) == 0) {
        /* Command: delay <value> */
        while (*command && !isspace(*command)) command++;
        while (*command && isspace(*command)) command++;
        controls->delay_coarse = strtof(command, NULL);
        return 0;
    } else if (strncmp(command, "step", 4) == 0) {
        /* Command: step <value> */
        while (*command && !isspace(*command)) command++;
        while (*command && isspace(*command)) command++;
        controls->step_size = strtof(command, NULL);
        return 0;
    } else if (strncmp(command, "enable", 6) == 0) {
        controls->filter_enabled = 1;
        return 0;
    } else if (strncmp(command, "disable", 7) == 0) {
        controls->filter_enabled = 0;
        return 0;
    }
    
    return -1;  /* Unknown command */
}

/* Update filter controller from controls */
void controls_apply_to_filter(UserControls *controls, FilterController *filter) {
    if (!controls || !filter) return;
    
    filter_controller_set_enabled(filter, controls->filter_enabled);
    filter_controller_set_step_size(filter, controls->step_size);
}

/* Update delay estimator from controls */
void controls_apply_to_delay(UserControls *controls, DelayEstimator *delay) {
    (void)controls;
    (void)delay;
    /* Delay controls applied in main loop */
}

/* Print help */
void controls_print_help(void) {
    printf("Available commands:\n");
    printf("  help, ?        - Show this help\n");
    printf("  status         - Toggle status display\n");
    printf("  quit, exit     - Quit application\n");
    printf("  delay <value>  - Set delay (samples)\n");
    printf("  step <value>   - Set LMS step size\n");
    printf("  enable         - Enable filter\n");
    printf("  disable        - Disable filter\n");
}

/* Print status */
void controls_print_status(UserControls *controls, FilterController *filter, DelayEstimator *delay) {
    if (!controls || !controls->show_status) return;
    
    printf("[ANC] Filter: %s, Step: %.6f, Delay: %.2f samples\n",
           controls->filter_enabled ? "ON" : "OFF",
           filter_controller_get_step_size(filter),
           delay_estimator_get_delay(delay));
}
