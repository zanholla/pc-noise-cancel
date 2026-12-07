/* 
 * Control interface header with internal declarations
 */

#ifndef CONTROLS_INTERNAL_H
#define CONTROLS_INTERNAL_H

#include "controls.h"

/* Internal structures */

/* Command handler function type */
typedef int (*CommandHandler)(UserControls *controls, const char *args);

/* Command table entry */
typedef struct {
    const char *name;
    CommandHandler handler;
    const char *help_text;
} CommandEntry;

/* Get command table */
const CommandEntry *controls_get_commands(size_t *count);

/* Parse floating-point argument */
int controls_parse_float(const char *str, float *value);

/* Parse integer argument */
int controls_parse_int(const char *str, int *value);

#endif /* CONTROLS_INTERNAL_H */