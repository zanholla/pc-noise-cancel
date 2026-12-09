/* 
 * Improved console interface for ANC processor
 * Provides better command handling and display
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>

/* Console colors */
#define COLOR_DEFAULT 7
#define COLOR_SUCCESS 10
#define COLOR_WARNING 14
#define COLOR_ERROR 12
#define COLOR_INFO 11

/* Console state */
typedef struct {
    int show_waveform;
    int show_help;
    int max_history;
    char **history;
    int history_count;
    int history_pos;
    HANDLE hConsole;
    CONSOLE_SCREEN_BUFFER_INFO orig_info;
} Console;

/* Create console */
Console *console_create(void) {
    Console *console = (Console *)calloc(1, sizeof(Console));
    if (!console) return NULL;
    
    console->show_waveform = 1;
    console->show_help = 0;
    console->max_history = 50;
    console->history = (char **)calloc(50, sizeof(char *));
    console->history_count = 0;
    console->history_pos = 0;
    
    /* Get console handle */
    console->hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    
    /* Try to set UTF-8 mode for proper character display */
    SetConsoleOutputCP(CP_UTF8);
    
    return console;
}

/* Destroy console */
void console_destroy(Console *console) {
    if (console) {
        for (int i = 0; i < console->history_count; i++) {
            free(console->history[i]);
        }
        free(console->history);
        free(console);
    }
}

/* Set console color */
void console_set_color(Console *console, int color) {
    (void)console;
    SetConsoleTextAttribute(console->hConsole, color);
}

/* Reset console color */
void console_reset_color(Console *console) {
    console_set_color(console, COLOR_DEFAULT);
}

/* Clear screen */
void console_clear(Console *console) {
    system("cls");
}

/* Print header */
void console_print_header(Console *console, const char *title) {
    console_clear(console);
    console_set_color(console, COLOR_SUCCESS);
    printf("\n");
    printf("========================================================================\n");
    printf("                         ANC Processor v2.0                             \n");
    printf("========================================================================\n");
    printf("%s\n", title);
    printf("\n");
    console_reset_color(console);
}

/* Print help */
void console_print_help(Console *console) {
    printf("\n");
    console_set_color(console, COLOR_INFO);
    printf("Commands:\n");
    printf("  help, ?        - Show this help message\n");
    printf("  clear          - Clear screen\n");
    printf("  status         - Toggle status display\n");
    printf("  quit, exit     - Quit application\n");
    printf("\n");
    printf("  delay <val>    - Set delay (samples)\n");
    printf("  fine <val>     - Set fine delay tuning (samples)\n");
    printf("  step <val>     - Set LMS step size (learning rate)\n");
    printf("  filter <on|off> - Enable/disable filter\n");
    printf("\n");
    printf("  loop <start> <end> - Set loop range (samples)\n");
    printf("  noloop         - Disable loop mode\n");
    printf("\n");
    printf("  search <center> <range> <step> - Start search (e.g., search 50 100 0.5)\n");
    printf("  searchdone     - Stop search and apply best\n");
    printf("\n");
    console_reset_color(console);
}

/* Print status bar */
void console_print_status(Console *console, const char *filter_state, float step, float delay, 
                          float fine, int loop_mode, int loop_start, int loop_end,
                          float best_delay, int search_mode, float error) {
    printf("\n");
    console_set_color(console, COLOR_INFO);
    printf("Status:\n");
    console_reset_color(console);
    
    printf("  Filter: %-6s  Step: %-8.6f  Delay: %-8.2f (+%-5.2f fine)\n",
           filter_state, step, delay, fine);
    
    if (loop_mode) {
        printf("  Loop:    [%5d - %5d] samples\n", loop_start, loop_end);
    }
    
    /* Show search progress if running */
    if (search_mode) {
        console_set_color(console, COLOR_WARNING);
        printf("  Search:  Best delay = %-8.2f  (current: %-8.2f) [RUNNING]\n", best_delay, fine);
        console_reset_color(console);
    }
    
    if (error < 0.1f) {
        console_set_color(console, COLOR_SUCCESS);
        printf("  Error:   %-8.4f  [GOOD]\n", error);
        console_reset_color(console);
    } else if (error < 0.5f) {
        console_set_color(console, COLOR_WARNING);
        printf("  Error:   %-8.4f  [OK]\n", error);
        console_reset_color(console);
    } else {
        printf("  Error:   %-8.4f  [HIGH]\n", error);
    }
    
    printf("\n");
}

/* Print waveform visualization */
void console_print_waveform(Console *console, const float *waveform, int size) {
    if (!console->show_waveform || !waveform || size < 10) return;
    
    printf("\n");
    console_set_color(console, COLOR_INFO);
    printf("Waveform (Last %d samples):\n", size);
    console_reset_color(console);
    
    /* Find max amplitude */
    float max_amp = 0.001f;
    for (int i = 0; i < size; i++) {
        float a = fabsf(waveform[i]);
        if (a > max_amp) max_amp = a;
    }
    
    /* Draw waveform using simple ASCII */
    int width = 76;
    int height = 8;
    
    for (int row = height - 1; row >= 0; row--) {
        printf("|");
        float threshold = ((float)row / height) * 2.0f - 1.0f;
        float next_threshold = ((float)(row + 1) / height) * 2.0f - 1.0f;
        
        for (int col = 0; col < width; col++) {
            int idx = (int)((float)col / width * size) % size;
            float val = waveform[idx];
            
            if (val > threshold * max_amp && val <= next_threshold * max_amp) {
                printf("#");
            } else if (val > -threshold * max_amp && val <= -next_threshold * max_amp) {
                printf("#");
            } else if (row == height / 2) {
                printf("-");
            } else {
                printf(" ");
            }
        }
        printf(" |\n");
    }
    
    console_set_color(console, COLOR_INFO);
    printf("+--------------------------------------------------------------------------+\n");
    console_reset_color(console);
}

/* Get user command */
int console_get_command(Console *console, char *buffer, int size) {
    printf("\n> ");
    fflush(stdout);
    
    if (fgets(buffer, size, stdin) == NULL) {
        return -1;
    }
    
    /* Remove newline */
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len-1] == '\n') {
        buffer[len-1] = '\0';
    }
    
    /* Skip whitespace */
    char *cmd = buffer;
    while (*cmd && isspace(*cmd)) cmd++;
    
    if (*cmd == '\0') return 0;
    
    /* Add to history */
    if (console->history_count < console->max_history) {
        console->history[console->history_count] = strdup(cmd);
        console->history_count++;
    }
    console->history_pos = console->history_count;
    
    /* Copy back */
    strcpy(buffer, cmd);
    return 0;
}

/* Parse command */
int console_parse_command(Console *console, const char *command, 
                          float *delay, float *fine, float *step, int *filter_enabled,
                          int *loop_mode, int *loop_start, int *loop_end,
                          int *search_mode, float *search_step, float *search_range,
                          float *search_center) {
    if (!command || !*command) return 0;
    
    /* Parse command */
    if (strncmp(command, "help", 4) == 0 || command[0] == '?') {
        console_print_help(console);
        return 0;
    } else if (strncmp(command, "clear", 5) == 0) {
        console_clear(console);
        return 0;
    } else if (strncmp(command, "status", 6) == 0) {
        console->show_waveform = !console->show_waveform;
        printf("Waveform display: %s\n", console->show_waveform ? "ON" : "OFF");
        return 0;
    } else if (strncmp(command, "quit", 4) == 0 || strncmp(command, "exit", 4) == 0) {
        return -1;  /* Signal to exit */
    } else if (strncmp(command, "delay", 5) == 0) {
        /* Command: delay <value> */
        const char *val = command + 5;
        while (*val && isspace(*val)) val++;
        *delay = strtof(val, NULL);
        printf("Delay set to %.2f samples\n", *delay);
        return 0;
    } else if (strncmp(command, "fine", 4) == 0) {
        /* Command: fine <value> */
        const char *val = command + 4;
        while (*val && isspace(*val)) val++;
        *fine = strtof(val, NULL);
        printf("Fine delay set to %.2f samples\n", *fine);
        return 0;
    } else if (strncmp(command, "step", 4) == 0) {
        /* Command: step <value> */
        const char *val = command + 4;
        while (*val && isspace(*val)) val++;
        *step = strtof(val, NULL);
        printf("Step size set to %.6f\n", *step);
        return 0;
    } else if (strncmp(command, "filter", 6) == 0) {
        const char *arg = command + 6;
        while (*arg && isspace(*arg)) arg++;
        if (strncmp(arg, "on", 2) == 0) {
            *filter_enabled = 1;
            printf("Filter: ON\n");
        } else if (strncmp(arg, "off", 3) == 0) {
            *filter_enabled = 0;
            printf("Filter: OFF\n");
        } else {
            printf("Usage: filter <on|off>\n");
        }
        return 0;
    } else if (strncmp(command, "loop", 4) == 0) {
        /* Command: loop <start> <end> */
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
        printf("Loop mode: [%d - %d] samples\n", *loop_start, *loop_end);
        return 0;
    } else if (strncmp(command, "noloop", 6) == 0) {
        *loop_mode = 0;
        printf("Loop mode: OFF\n");
        return 0;
    } else if (strncmp(command, "search ", 7) == 0 || strcmp(command, "search") == 0) {
        /* Command: search <center> <range> <step> */
        const char *val = command + 6;
        while (*val && isspace(*val)) val++;
        *search_center = strtof(val, NULL);
        val = strchr(val, ' ');
        if (val) {
            val++;
            while (*val && isspace(*val)) val++;
            *search_range = strtof(val, NULL);
            val = strchr(val, ' ');
            if (val) {
                val++;
                while (*val && isspace(*val)) val++;
                *search_step = strtof(val, NULL);
            }
        }
        *search_mode = 1;
        printf("Search mode: center=%.2f, range=%.2f, step=%.4f\n", 
               *search_center, *search_range, *search_step);
        return 0;
    } else if (strncmp(command, "searchdone", 10) == 0) {
        *search_mode = 0;
        printf("Search completed\n");
        return 0;
    } else if (strncmp(command, "auto", 4) == 0) {
        const char *val = command + 4;
        while (*val && isspace(*val)) val++;
        int enabled = strtol(val, NULL, 10);
        printf("Auto-delay: %s\n", enabled ? "ON" : "OFF");
        return 0;
    }
    
    printf("Unknown command: %s\n", command);
    printf("Type 'help' for available commands\n");
    return 0;
}

/* Print separator */
void console_print_separator(Console *console) {
    console_set_color(console, COLOR_INFO);
    printf("\n├───────────────────────────────────────────────────────────────────────────────┤\n");
    console_reset_color(console);
}

/* Print notification */
void console_print_notification(Console *console, const char *message, int type) {
    if (type == 0) {  /* Info */
        console_set_color(console, COLOR_SUCCESS);
    } else if (type == 1) {  /* Warning */
        console_set_color(console, COLOR_WARNING);
    } else {  /* Error */
        console_set_color(console, COLOR_ERROR);
    }
    printf("\n[!] %s\n", message);
    console_reset_color(console);
}
