/* 
 * Improved console interface for ANC processor
 * Provides better command handling and display
 */

#ifndef CONSOLE_H
#define CONSOLE_H

#include <windows.h>

/* Console colors */
#define CONSOLE_DEFAULT 7
#define CONSOLE_SUCCESS 10
#define CONSOLE_WARNING 14
#define CONSOLE_ERROR 12
#define CONSOLE_INFO 11

/* Console state */
typedef struct {
    int show_waveform;
    int max_history;
    char **history;
    int history_count;
    int history_pos;
    HANDLE hConsole;
} Console;

/* Create console */
Console *console_create(void);

/* Destroy console */
void console_destroy(Console *console);

/* Set console color */
void console_set_color(Console *console, int color);

/* Reset console color */
void console_reset_color(Console *console);

/* Clear screen */
void console_clear(Console *console);

/* Print header */
void console_print_header(Console *console, const char *title);

/* Print help */
void console_print_help(Console *console);

/* Print status bar */
void console_print_status(Console *console, const char *filter_state, float step, float delay, 
                          float fine, int loop_mode, int loop_start, int loop_end,
                          float best_delay, int search_mode, float error);

/* Print waveform visualization */
void console_print_waveform(Console *console, const float *waveform, int size);

/* Get user command */
int console_get_command(Console *console, char *buffer, int size);

/* Parse command */
int console_parse_command(Console *console, const char *command, 
                          float *delay, float *fine, float *step, int *filter_enabled,
                          int *loop_mode, int *loop_start, int *loop_end,
                          int *search_mode, float *search_step, float *search_range,
                          float *search_center);

/* Print separator */
void console_print_separator(Console *console);

/* Print notification */
void console_print_notification(Console *console, const char *message, int type);

#endif /* CONSOLE_H */
