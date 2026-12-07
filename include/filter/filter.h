/* 
 * Adaptive filtering module - main header
 */

#ifndef FILTER_H
#define FILTER_H

#include "filter/lms_filter.h"
#include "filter/filter_controller.h"

/* Create filter with default parameters */
LMSFilter *filter_create_default(void);

/* Process single sample */
float filter_process(LMSFilter *filter, float input, float reference);

/* Process multiple samples */
void filter_process_block(LMSFilter *filter, const float *input, const float *reference, float *output, size_t count);

/* Get filter weight */
float filter_get_weight(LMSFilter *filter, size_t tap);

/* Set filter weight */
void filter_set_weight(LMSFilter *filter, size_t tap, float value);

#endif /* FILTER_H */