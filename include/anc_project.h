/* 
 * Header guard for main include file
 * Include this to get access to all project headers
 */

#ifndef ANC_PROJECT_H
#define ANC_PROJECT_H

/* Audio I/O layer */
#include "audio/audio_common.h"
#include "audio/audio_linux.h"
#include "audio/audio_windows.h"

/* Delay estimation */
#include "delay/cross_correlate.h"
#include "delay/delay_estimator.h"

/* Adaptive filtering */
#include "filter/lms_filter.h"
#include "filter/filter_controller.h"

/* User controls */
#include "control/controls.h"
#include "control/config.h"

/* Utility functions */
#include <math.h>
#include <stdlib.h>
#include <string.h>

#endif /* ANC_PROJECT_H */