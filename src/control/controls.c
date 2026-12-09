/* 
 * Control interface implementation
 * Handles user input and configuration
 */

#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdio.h>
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
    
    /* Loop mode */
    controls->loop_mode = 0;
    controls->loop_start = 0;
    controls->loop_end = 0;
    
    /* Search mode */
    controls->search_mode = 0;
    controls->search_step = 0.1f;
    controls->search_range = 100.0f;
    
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
    } else if (strncmp(command, "loop", 4) == 0) {
        /* Command: loop <start> <end> - Set loop range in samples */
        char *endptr;
        while (*command && !isspace(*command)) command++;
        controls->loop_start = (int)strtol(command, &endptr, 10);
        if (*endptr) {
            command = endptr;
            while (*command && isspace(*command)) command++;
            controls->loop_end = (int)strtol(command, &endptr, 10);
        }
        controls->loop_mode = 1;
        return 0;
    } else if (strncmp(command, "noloop", 6) == 0) {
        controls->loop_mode = 0;
        return 0;
    } else if (strncmp(command, "search", 6) == 0) {
        /* Command: search <range> <step> */
        char *endptr;
        while (*command && !isspace(*command)) command++;
        controls->search_range = strtof(command, &endptr);
        if (*endptr) {
            command = endptr;
            while (*command && isspace(*command)) command++;
            controls->search_step = strtof(command, &endptr);
        }
        controls->search_mode = 1;
        return 0;
    } else if (strncmp(command, "searchdone", 10) == 0) {
        controls->search_mode = 0;
        return 0;
    } else if (strncmp(command, "fine", 4) == 0) {
        /* Command: fine <value> - Set fine delay tuning */
        while (*command && !isspace(*command)) command++;
        while (*command && isspace(*command)) command++;
        controls->delay_fine = strtof(command, NULL);
        return 0;
    } else if (strncmp(command, "auto", 4) == 0) {
        /* Command: auto <0|1> - Enable auto-delay */
        while (*command && !isspace(*command)) command++;
        while (*command && isspace(*command)) command++;
        controls->auto_delay = strtol(command, NULL, 10);
        return 0;
    }
    
    return -1;  /* Unknown command */
}

/* Update filter controller from controls */
void controls_apply_to_filter(UserControls *controls, FilterController *filter) {
    if (!controls || !filter) return;
    
    filter_controller_set_enabled(filter, controls->filter_enabled);
    filter_controller_set_step_size(filter, controls->step_size);
    
    /* Only apply delay_coarse if search is not running */
    if (!filter_controller_is_search_running(filter)) {
        filter_controller_set_delay(filter, controls->delay_coarse);
    }
    filter_controller_set_delay_fine_tune(filter, controls->delay_fine);
    
    if (controls->loop_mode) {
        filter_controller_enable_loop_mode(filter, 1);
        filter_controller_set_loop_range(filter, controls->loop_start, controls->loop_end);
    }
    
    if (controls->search_mode) {
        filter_controller_start_search(filter, controls->search_range, controls->search_step);
    }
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
    printf("  delay <val>    - Set delay (samples)\n");
    printf("  fine <val>     - Set fine delay tuning (samples)\n");
    printf("  step <val>     - Set LMS step size\n");
    printf("  enable         - Enable filter\n");
    printf("  disable        - Disable filter\n");
    printf("  loop <start> <end> - Set loop mode (samples range)\n");
    printf("  noloop         - Disable loop mode\n");
    printf("  search <range> <step> - Start assisted search\n");
    printf("  searchdone     - Stop assisted search\n");
    printf("  auto <0|1>     - Enable auto-delay search\n");
}

/* Print status */
void controls_print_status(UserControls *controls, FilterController *filter, DelayEstimator *delay) {
    if (!controls || !controls->show_status) return;
    
    float best_delay = filter_controller_get_best_delay(filter);
    int waveform_size = 0;
    const float *waveform = filter_controller_get_waveform(filter, &waveform_size);
    
    printf("[ANC] Filter: %s, Step: %.6f, Delay: %.2f",
           controls->filter_enabled ? "ON" : "OFF",
           filter_controller_get_step_size(filter),
           delay_estimator_get_delay(delay));
    
    if (controls->delay_fine != 0.0f) {
        printf(" (+%.2f fine)", controls->delay_fine);
    }
    
    if (controls->loop_mode) {
        printf(", Loop: %d-%d", controls->loop_start, controls->loop_end);
    }
    
    if (controls->search_mode) {
        printf(", Search: best=%.2f", best_delay);
    }
    
    if (controls->auto_delay) {
        printf(", Auto: ON");
    }
    
    printf("\n");
    
    /* Show waveform visualization if available */
    if (waveform && waveform_size > 0) {
        /* Find min/max for scaling */
        float min_val = 1.0f;
        float max_val = -1.0f;
        for (int i = 0; i < waveform_size; i++) {
            float v = fabsf(waveform[i]);
            if (v < min_val) min_val = v;
            if (v > max_val) max_val = v;
        }
        
        /* Scale to 40 characters */
        printf("[Wave] ");
        int bar_width = 40;
        for (int i = 0; i < bar_width; i++) {
            int idx = (int)((float)i / bar_width * waveform_size);
            float val = waveform[idx];
            float normalized = (max_val > 0) ? (val / max_val) : 0;
            int bar_len = (int)(normalized * 10);
            
            if (bar_len > 10) bar_len = 10;
            
            printf("|");
            for (int j = 0; j < bar_len; j++) {
                printf("#");
            }
            for (int j = bar_len; j < 10; j++) {
                printf(" ");
            }
        }
        printf("]\n");
    }
}
