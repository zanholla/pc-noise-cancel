/* 
 * User controls module - main header
 */

#ifndef CONTROLS_H
#define CONTROLS_H

#include "control/controls.h"
#include "control/config.h"

/* Parse command line arguments */
int controls_parse_args(UserControls *controls, int argc, char *argv[]);

/* Process console command */
int controls_process(UserControls *controls, const char *command);

/* Apply controls to filter controller */
void controls_apply(UserControls *controls, FilterController *filter);

/* Print help */
void controls_print_help(void);

/* Print status */
void controls_print_status(UserControls *controls, FilterController *filter, DelayEstimator *delay);

#endif /* CONTROLS_H */