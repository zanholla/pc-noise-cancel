/* 
 * Delay estimation module - main header
 */

#ifndef DELAY_H
#define DELAY_H

#include "delay/delay_estimator.h"
#include "delay/cross_correlate.h"

/* Compute delay between two signals */
float delay_compute(const float *signal1, const float *signal2, size_t length);

/* Update delay estimate with new data */
void delay_update(DelayEstimator *estimator, const float *reference, const float *signal, size_t count);

/* Get current delay estimate */
float delay_get(DelayEstimator *estimator);

/* Get smoothed delay estimate */
float delay_get_smooth(DelayEstimator *estimator);

#endif /* DELAY_H */