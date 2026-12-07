/* 
 * Control interface - internal command handlers
 */

#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "controls_internal.h"

/* Command handler for delay command */
static int cmd_delay(UserControls *controls, const char *args) {
    if (!args || !*args) {
        printf("Usage: delay <samples>\n");
        return -1;
    }
    
    char *endptr;
    float delay = strtof(args, &endptr);
    
    if (endptr == args) {
        printf("Invalid delay value: %s\n", args);
        return -1;
    }
    
    controls->delay_coarse = delay;
    printf("Delay set to %.2f samples\n", delay);
    
    return 0;
}

/* Command handler for step size command */
static int cmd_step(UserControls *controls, const char *args) {
    if (!args || !*args) {
        printf("Usage: step <value>\n");
        return -1;
    }
    
    char *endptr;
    float step = strtof(args, &endptr);
    
    if (endptr == args) {
        printf("Invalid step size: %s\n", args);
        return -1;
    }
    
    controls->step_size = step;
    printf("Step size set to %.6f\n", step);
    
    return 0;
}

/* Command handler for enable command */
static int cmd_enable(UserControls *controls, const char *args) {
    (void)args;
    controls->filter_enabled = 1;
    printf("Filter enabled\n");
    return 0;
}

/* Command handler for disable command */
static int cmd_disable(UserControls *controls, const char *args) {
    (void)args;
    controls->filter_enabled = 0;
    printf("Filter disabled\n");
    return 0;
}

/* Command handler for help command */
static int cmd_help(UserControls *controls, const char *args) {
    (void)controls;
    (void)args;
    controls_print_help();
    return 0;
}

/* Command handler for status command */
static int cmd_status(UserControls *controls, const char *args) {
    (void)args;
    controls->show_status = !controls->show_status;
    printf("Status display: %s\n", controls->show_status ? "ON" : "OFF");
    return 0;
}

/* Command handler for quit command */
static int cmd_quit(UserControls *controls, const char *args) {
    (void)controls;
    (void)args;
    printf("Exiting...\n");
    return -1;
}

/* Process console command */
int controls_internal_process(UserControls *controls, const char *command) {
    if (!controls || !command) return -1;
    
    /* Skip whitespace */
    while (*command && isspace(*command)) command++;
    
    /* Check for empty command */
    if (*command == '\0') return 0;
    
    /* Parse command */
    if (strncmp(command, "delay", 5) == 0) {
        while (*command && !isspace(*command)) command++;
        return cmd_delay(controls, command);
    } else if (strncmp(command, "step", 4) == 0) {
        while (*command && !isspace(*command)) command++;
        return cmd_step(controls, command);
    } else if (strncmp(command, "enable", 6) == 0) {
        return cmd_enable(controls, command);
    } else if (strncmp(command, "disable", 7) == 0) {
        return cmd_disable(controls, command);
    } else if (strncmp(command, "status", 6) == 0) {
        return cmd_status(controls, command);
    } else if (strncmp(command, "quit", 4) == 0 || strncmp(command, "exit", 4) == 0) {
        return cmd_quit(controls, command);
    } else if (strncmp(command, "help", 4) == 0 || command[0] == '?') {
        return cmd_help(controls, command);
    }
    
    printf("Unknown command: %s\n", command);
    return -1;
}
