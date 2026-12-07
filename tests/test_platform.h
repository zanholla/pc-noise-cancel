/* 
 * Delay estimation test helper
 * Platform-specific test setup
 */

#ifndef DELAY_TEST_PLATFORM_H
#define DELAY_TEST_PLATFORM_H

#include <stdint.h>

/* Platform-specific test utilities */

/* Get current time in milliseconds */
uint64_t test_get_time_ms(void);

/* Get random float in range [-1, 1] */
float test_random_float(void);

/* Get random integer in range */
int test_random_int(int min, int max);

#endif /* DELAY_TEST_PLATFORM_H */