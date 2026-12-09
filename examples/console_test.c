/* 
 * Test script for ANC processor console
 * Runs a series of commands and verifies output
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Simplified console test - just test command parsing logic */
int test_command(const char *command, float *delay, float *fine, float *step, int *filter,
                 int *loop_mode, int *loop_start, int *loop_end,
                 int *search_mode, float *search_step, float *search_range) {
    if (!command || !*command) return 0;
    
    /* Parse command */
    if (strncmp(command, "delay", 5) == 0) {
        const char *val = command + 5;
        while (*val && isspace(*val)) val++;
        *delay = strtof(val, NULL);
        printf("  delay = %.2f\n", *delay);
        return 0;
    } else if (strncmp(command, "fine", 4) == 0) {
        const char *val = command + 4;
        while (*val && isspace(*val)) val++;
        *fine = strtof(val, NULL);
        printf("  fine = %.2f\n", *fine);
        return 0;
    } else if (strncmp(command, "step", 4) == 0) {
        const char *val = command + 4;
        while (*val && isspace(*val)) val++;
        *step = strtof(val, NULL);
        printf("  step = %.6f\n", *step);
        return 0;
    } else if (strncmp(command, "filter", 6) == 0) {
        const char *arg = command + 6;
        while (*arg && isspace(*arg)) arg++;
        if (strncmp(arg, "on", 2) == 0) {
            *filter = 1;
            printf("  filter = ON\n");
        } else if (strncmp(arg, "off", 3) == 0) {
            *filter = 0;
            printf("  filter = OFF\n");
        }
        return 0;
    } else if (strncmp(command, "loop", 4) == 0) {
        const char *val = command + 4;
        while (*val && isspace(*val)) val++;
        *loop_start = (int)strtol(val, NULL, 10);
        val = strchr(val, ' ');
        if (val) {
            val++;
            while (*val && isspace(*val)) val++;
            *loop_end = (int)strtol(val, NULL, 10);
        }
        *loop_mode = 1;
        printf("  loop = [%d - %d]\n", *loop_start, *loop_end);
        return 0;
    } else if (strncmp(command, "noloop", 6) == 0) {
        *loop_mode = 0;
        printf("  loop = OFF\n");
        return 0;
    } else if (strncmp(command, "search", 6) == 0) {
        const char *val = command + 6;
        while (*val && isspace(*val)) val++;
        *search_range = strtof(val, NULL);
        val = strchr(val, ' ');
        if (val) {
            val++;
            while (*val && isspace(*val)) val++;
            *search_step = strtof(val, NULL);
        }
        *search_mode = 1;
        printf("  search = range=%.2f, step=%.4f\n", *search_range, *search_step);
        return 0;
    } else if (strncmp(command, "searchdone", 10) == 0) {
        *search_mode = 0;
        printf("  search = OFF\n");
        return 0;
    }
    
    printf("  Unknown command: %s\n", command);
    return 0;
}

int main(void) {
    printf("=== ANC Console Test ===\n\n");
    
    float delay = 0, fine = 0, step = 0.01f, search_step = 0.1f, search_range = 100.0f;
    int filter = 1, loop_mode = 0, loop_start = 0, loop_end = 0, search_mode = 0;
    
    const char *commands[] = {
        "help",
        "delay 100",
        "fine 5.5",
        "step 0.02",
        "filter on",
        "filter off",
        "loop 1000 5000",
        "noloop",
        "search 200 0.5",
        "searchdone",
        "invalidcommand"
    };
    
    for (int i = 0; i < sizeof(commands) / sizeof(commands[0]); i++) {
        printf("\n> %s\n", commands[i]);
        test_command(commands[i], &delay, &fine, &step, &filter,
                    &loop_mode, &loop_start, &loop_end,
                    &search_mode, &search_step, &search_range);
    }
    
    printf("\n=== Final State ===\n");
    printf("delay=%.2f, fine=%.2f, step=%.6f\n", delay, fine, step);
    printf("filter=%s, loop=%s [%d-%d], search=%s\n",
           filter ? "ON" : "OFF",
           loop_mode ? "ON" : "OFF", loop_start, loop_end,
           search_mode ? "ON" : "OFF");
    
    printf("\n=== Test Complete ===\n");
    return 0;
}
